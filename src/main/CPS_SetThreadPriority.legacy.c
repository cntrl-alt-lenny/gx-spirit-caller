#include <nitro/os_thread.h>

extern int gCPS_ThreadPriority;
extern OSThread gCpsTcpipThread, gCpsMaintenanceThread;

void CPS_SetThreadPriority(unsigned int priority) {
    gCPS_ThreadPriority = priority;
    OS_SetThreadPriority(&gCpsTcpipThread, priority);
    OS_SetThreadPriority(&gCpsMaintenanceThread, priority);
}
