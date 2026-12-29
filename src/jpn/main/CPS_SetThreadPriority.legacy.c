#include "../game/cps_threads.h"
#include <nitro/os_thread.h>

extern int gCPS_ThreadPriority;

void CPS_SetThreadPriority(unsigned int priority) {
    gCPS_ThreadPriority = priority;
    OS_SetThreadPriority(&gCpsTcpipThread, priority);
    OS_SetThreadPriority(&gCpsMaintenanceThread, priority);
}
