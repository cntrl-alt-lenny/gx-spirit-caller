#include "ov004_wifi_task.h"

extern void Ov004_DoNothingBeforeLeave(void);

/* The first call is empty. Leave on the eighth frame. */
void Ov004_WaitEightFramesThenLeave(WifiTask *task) {
    if (TakeIsNew(task)) {
        Ov004_DoNothingBeforeLeave();
    }
    if (++task->frame < 8) {
        return;
    }
    SetState(task, WIFI_LEAVE);
}
