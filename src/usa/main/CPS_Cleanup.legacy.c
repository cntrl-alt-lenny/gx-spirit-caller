#include "../game/network_packets.h"
#include "../game/thread_ops.h"
#include "../game/cps_receive.h"
#include "../game/cps_threads.h"

#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

/* Wait for the maintenance thread and destroy the TCP/IP thread before clearing receive state. */
void CPS_Cleanup(void) {
    CPS_CalmDown();
    OS_JoinThread(&gCpsMaintenanceThread);
    OS_DestroyThread(&gCpsTcpipThread);
    gCpsReceiveWaitThread = 0;
    reset_network_vars(0);
    gCPS_ReceiveBuffer = 0;
    gCpsReceiveBufferSize = 0;
}
