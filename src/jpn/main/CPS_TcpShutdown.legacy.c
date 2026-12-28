/* Ends the running thread's connection: first SSL, if the socket uses it, then TCP. What is sent
 * depends on how far each of them is. */
#include "../game/cps.h"

extern void CPSi_SslShutdown(CpsSocket *socket);
extern void CPSi_TcpShutdownRaw(CpsSocket *socket);

void CPS_TcpShutdown(void) {
    CpsSocket *socket = gOsThreadInfo.current->socket;

    if (socket == NULL) {
        return;
    }
    if (socket->useSsl != 0) {
        CPSi_SslShutdown(socket);
    }
    CPSi_TcpShutdownRaw(socket);
}
