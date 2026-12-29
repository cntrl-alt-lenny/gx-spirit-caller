#include "../game/cps.h"
#include "../game/cps_threads.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern int gCPS_StopMaintenance;

int CPS_CalmDown(void) {
    int saved = OS_DisableIrq();
    int result = OS_IsThreadTerminated(&gCpsMaintenanceThread);
    if (result == 0) {
        if (gCPS_StopMaintenance == 0) {
            gCPS_StopMaintenance = 1;
            OS_WakeupThreadDirect(&gCpsMaintenanceThread);
        }
    }
    OS_RestoreIrq(saved);
    return result;
}
