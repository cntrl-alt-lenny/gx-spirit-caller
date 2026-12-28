/* Sets the ports and the remote address of the running thread's socket. A local port of 0 means
 * pick one; a remote address of 127.0.0.1 means our own. */
#include "../game/cps.h"

extern u16 CPS_SocGetEport(void);

void Cps_SetSocketEndpoints(int localPort, int remotePort, int remoteAddress) {
    CpsSocket *socket = gOsThreadInfo.current->socket;

    if (socket == NULL) {
        return;
    }
    if (remoteAddress == CPS_LOOPBACK_ADDRESS) {
        remoteAddress = gOwnIpAddress;
    }
    socket->setRemotePort = remotePort;
    socket->remotePort = socket->setRemotePort;
    socket->setRemoteAddress = remoteAddress;
    socket->remoteAddress = socket->setRemoteAddress;
    if (localPort != 0) {
        socket->localPort = localPort;
        return;
    }
    socket->localPort = CPS_SocGetEport();
}
