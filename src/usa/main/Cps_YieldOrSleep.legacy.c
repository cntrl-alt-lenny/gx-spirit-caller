#include "../game/sockets.h"
#include "../game/thread_ops.h"
#include <nitro/os_sync.h>

extern int gCpsPollSleepTime;

void Cps_YieldOrSleep(void) {
    if (gCpsPollSleepTime == 0) {
        OS_YieldThread();
    } else {
        OS_Sleep(gCpsPollSleepTime);
    }
}
