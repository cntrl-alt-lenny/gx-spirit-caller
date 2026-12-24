#include "ov004_wifi_task.h"

void Ov004_ShowError(WifiTask *task, int code, int unused, int index, char *fallback) {
    Ov004_FormatError(task->text, sizeof(task->text), code, unused, index, fallback);
    Ov004_OpenDialog(&gOv004_Dialog, task->text, DIALOG_OK | DIALOG_SECOND_LOOK);
}
