/* Waits up to 39 ticks (OS_GetTick() >> 16), while the link is up, for the connection to close,
 * then marks it closed. */
#include <nitro/os_time.h>

#include "../game/cps.h"

extern int (*gCpsLinkIsOnFunc)(void); /* is the link up */
extern void CPSi_SslClose(CpsSocket *socket);
extern void Cps_YieldOrSleep(void);

void CPS_TcpClose(void) {
    CpsSocket *socket = gOsThreadInfo.current->socket;
    unsigned int start;

    if (socket == NULL) {
        return;
    }

    if (socket->useSsl != 0) {
        CPSi_SslClose(socket);
    }

    start = (unsigned int)(OS_GetTick() >> 16);

    while (gCpsLinkIsOnFunc() != 0 && socket->state != CPS_STATE_CLOSED &&
           (int)((unsigned int)(OS_GetTick() >> 16) - start) < 39) {
        Cps_YieldOrSleep();
    }

    socket->state = CPS_STATE_CLOSED;
}
