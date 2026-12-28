/* Connects the running thread's socket. Returns 0 on success, nonzero on failure. */
#include "../game/cps.h"

extern int CPSi_SslConnect(CpsSocket *socket);
extern int CPSi_TcpConnectRaw(CpsSocket *socket);

int CPS_TcpConnect(void) {
    CpsSocket *socket = gOsThreadInfo.current->socket;

    if (socket == NULL) {
        goto ret1;
    }
    if (socket->useSsl == 0) {
        goto raw;
    }
    return CPSi_SslConnect(socket);
raw:
    return CPSi_TcpConnectRaw(socket);
ret1:
    return 1;
}
