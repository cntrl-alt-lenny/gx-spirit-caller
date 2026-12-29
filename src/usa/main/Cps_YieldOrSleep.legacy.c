#include "../game/cps_data.h"
#include "../game/sockets.h"
#include "../game/thread_ops.h"
#include <nitro/os_sync.h>

void Cps_YieldOrSleep(void) {
    if (gCpsPollSleepTime == 0) {
        OS_YieldThread();
    } else {
        OS_Sleep(gCpsPollSleepTime);
    }
}
