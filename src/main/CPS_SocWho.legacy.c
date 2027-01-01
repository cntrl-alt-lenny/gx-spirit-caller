/* Who is at the other end: returns the remote address and gives the remote port and our own address,
 * each if asked for. 0 without a connection. */
#include "game/cps.h"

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
