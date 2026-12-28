/* CPS_Cleanup: tear down: run CPS_CalmDown, release the two lock objects
 * and clear the three state words. */
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

extern char gCpsMaintenanceThread[];
extern OSThread gCpsTcpipThread;
extern int gCpsReceiveWaitThread;
extern int gCPS_ReceiveBuffer;
extern volatile unsigned int gCpsReceiveBufferSize;
extern int CPS_CalmDown(void);
extern void OS_DestroyThread(OSThread *thread);
extern void reset_network_vars(int networkState);

void CPS_Cleanup(void) {
    CPS_CalmDown();
    OS_JoinThread(gCpsMaintenanceThread);
    OS_DestroyThread(&gCpsTcpipThread);
    gCpsReceiveWaitThread = 0;
    reset_network_vars(0);
    gCPS_ReceiveBuffer = 0;
    gCpsReceiveBufferSize = 0;
}
