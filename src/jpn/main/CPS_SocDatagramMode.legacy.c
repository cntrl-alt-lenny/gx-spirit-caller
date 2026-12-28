/* Makes the running thread's socket a UDP socket and drops what it has received. */
#include "../game/cps.h"

void CPS_SocDatagramMode(void) {
    CpsSocket *socket = gOsThreadInfo.current->socket;

    if (socket) {
        socket->state = CPS_STATE_DATAGRAM;
        socket->receiveLength = 0;
    }
}
