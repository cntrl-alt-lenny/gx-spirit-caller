#include "ov004_wifi_task.h"

/* The message stays: only turning the console off helps. */
void Ov004_HandleFatalError(WifiTask *task) {
    int type, code, isNew;

    isNew = TakeIsNew(task);
    if (isNew) {
        type = func_020334fc(func_02032638());
        code = func_020334f4(func_02032638());
        task->errorText = func_020340c4(type, code);
        Ov004_ShowError(task, code, 0, task->errorText, GameText_Get(TEXT_FATAL_ERROR));
    }
}
