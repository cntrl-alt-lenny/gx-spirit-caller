/* CPS_SocWho: for a connection in state 4 or 10, report fields 0x18 and
 * 0x14 through the (optional) out pointers and return field 0x1c; else 0. */
#include "../game/cps.h"

int CPS_SocWho(unsigned short *remotePort, int *localAddress) {
    CpsSocket *socket = gOsThreadInfo.current->socket;

    if (socket != 0) {
        if (socket->state == CPS_STATE_ESTABLISHED || socket->state == CPS_STATE_DATAGRAM) {
            if (remotePort != 0) {
                *remotePort = socket->remotePort;
            }
            if (localAddress != 0) {
                *localAddress = socket->localAddress;
            }
            return socket->remoteAddress;
        }
    }
    return 0;
}
