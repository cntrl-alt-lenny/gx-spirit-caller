/* Connects the running thread's socket. Returns 0 on success, nonzero on failure. */
#include "../game/cps.h"

int CPS_TcpConnect(void) {
    CpsSocket *socket = gOsThreadInfo.current->socket;

    if (socket != NULL) {
        if (socket->useSsl != 0) {
            return CPSi_SslConnect(socket);
        }
        return CPSi_TcpConnectRaw(socket);
    }
    return 1;
}
