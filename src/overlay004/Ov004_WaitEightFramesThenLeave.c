#include "ov004_wifi_task.h"

extern void func_ov004_021d3c88(void);

/* The first call is empty. Leave on the eighth frame. */
void Ov004_WaitEightFramesThenLeave(WifiTask *task) {
    if (TakeIsNew(task)) {
        func_ov004_021d3c88();
    }
    if (++task->frame < 8) {
        return;
    }
    SetState(task, WIFI_LEAVE);
}
