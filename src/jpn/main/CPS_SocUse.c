/* Takes the registered socket into use by the running thread, closed and empty. */
#include "../game/cps.h"

void CPS_SocUse(void) {
    OSThread *thread = gOsThreadInfo.current;
    CpsSocket *socket = thread->socket;

    if (!socket) {
        return;
    }
    socket->thread = thread;
    socket->state = CPS_STATE_CLOSED;
    socket->receiveLength = 0;
    socket->pendingLength = 0;
    socket->udpCallback = NULL;
}
