#include "ov004_wifi_task.h"

extern void Ov004_DoNothingBeforeLeave(void);

/* The handler increments the counter even on the first call and leaves when it reaches eight.
 * The dispatcher also increments it. */
void Ov004_WaitForLeaveDelay(WifiTask *task) {
    if (TakeIsNew(task)) {
        Ov004_DoNothingBeforeLeave();
    }
    if (++task->frame < 8) {
        return;
    }
    SetState(task, WIFI_LEAVE);
}
