#include "ov004_wifi_task.h"

#define TASK_FLAGS 0x700000000000000ull

/* Returns the number of the task, 0 without one. */
u64 Ov004_CreateWifiTask(void) {
    WifiTask *task;
    u64 result;

    task = Task_AllocMemory(sizeof(WifiTask), (int)TASK_FLAGS, (int)(TASK_FLAGS >> 32));
    if (task != 0) {
        Task_ClearMemory(task, sizeof(WifiTask));
        result = Task_ScheduleNode(&task->node, TASK_FLAGS, Ov004_RunWifiTask, Ov004_EndWifiTask);
        if (result == 0 || Ov004_InitWifiTask(task) < 0) {
            Task_EndNode(&task->node);
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
