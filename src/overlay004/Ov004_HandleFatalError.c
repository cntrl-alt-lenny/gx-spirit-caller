#include "ov004_wifi_task.h"

/* The message stays: only turning the console off helps. */
void Ov004_HandleFatalError(WifiTask *task) {
    int type, code, isNew;

    isNew = TakeIsNew(task);
    if (isNew) {
        type = func_0203354c(func_0203268c());
        code = func_02033544(func_0203268c());
        task->errorText = func_02034114(type, code);
        Ov004_ShowError(task, code, 0, task->errorText, GameText_Get(TEXT_FATAL_ERROR));
    }
}
