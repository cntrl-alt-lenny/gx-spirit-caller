/* Sets the root certificates for the SSL connection of the running thread's socket. */
#include "../game/cps.h"

void CPS_SetRootCa(CpsSslPublicKey **rootCas, int count) {
    CpsSocket *socket = gOsThreadInfo.current->socket;
    CpsSsl *ssl;

    if (!socket) {
        return;
    }
    ssl = socket->ssl;
    if (ssl) {
        ssl->rootCas = rootCas;
        ssl->rootCaCount = count;
    }
}
