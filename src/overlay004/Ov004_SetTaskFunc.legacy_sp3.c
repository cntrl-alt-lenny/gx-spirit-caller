#include "ov004_wifi.h"

void Ov004_SetTaskFunc(UiTask *task, UiTaskFunc func) {
    task->func = func;
}
