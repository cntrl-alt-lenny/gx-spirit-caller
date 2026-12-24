#include "ov004_wifi.h"

void Ov004_EndSettingsMove(void) {
    Ov004_AddTask(UI_TASKS_FRAME, Ov004_CloseMove, 0, UI_TASK_PRIORITY);
}
