#include "../game/cps_data.h"
#include "../game/cps_threads.h"
#include <nitro/os_thread.h>

void CPS_SetThreadPriority(unsigned int priority) {
    gCPS_ThreadPriority = priority;
    OS_SetThreadPriority(&gCpsTcpipThread, priority);
    OS_SetThreadPriority(&gCpsMaintenanceThread, priority);
}
