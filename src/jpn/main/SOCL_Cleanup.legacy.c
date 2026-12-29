#include "../game/socket_service.h"
#include "../game/thread_ops.h"
#include "../game/sockets.h"

extern void CPS_Cleanup(void);
extern void CPS_SetScavengerCallback(void *p);

/* Free the receive buffer only if startup allocated it on behalf of the caller. */
int SOCL_Cleanup(void) {
    int result;

    if (gSoclSavedIpAddress == 0) {
        gSoclSavedIpAddress = gOwnIpAddress;
    }

    while (SOCL_CalmDown() == SOCL_ERROR_BUSY) {
        OS_Sleep(100);
    }

    result = SOCLi_CleanupCommandPacketQueue();
    if (result >= 0) {
        CPS_Cleanup();
        CPS_SetScavengerCallback(0);
        if (gSoclConfig->receiveBuffer == 0) {
            gSoclConfig->free(gSOCLi_CpsSettings.receiveBuffer);
        }
        gSoclConfig = 0;
    }
    return result;
}
