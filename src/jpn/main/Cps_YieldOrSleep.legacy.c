#include <nitro/os_sync.h>

extern int gCpsPollSleepTime;
extern void OS_Sleep(unsigned int delay);

void Cps_YieldOrSleep(void) {
    if (gCpsPollSleepTime == 0) {
        OS_YieldThread();
    } else {
        OS_Sleep(gCpsPollSleepTime);
    }
}
