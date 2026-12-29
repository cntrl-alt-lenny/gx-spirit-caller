#include "../game/cps.h"

void CPS_SocRelease(void) {
    CpsSocket *socket = gOsThreadInfo.current->socket;

    if (socket != 0) {
        socket->thread = 0;
    }
}
