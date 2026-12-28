#include "../game/cps.h"

extern void CPSi_SslConsume(unsigned int size, CpsSocket *socket);
extern void CPSi_SocConsumeRaw(int size, CpsSocket *socket);

void CPS_SocConsume(int size) {
    CpsSocket *socket = gOsThreadInfo.current->socket;

    if (socket == 0) {
        return;
    }
    if (socket->useSsl != 0) {
        CPSi_SslConsume(size, socket);
    } else {
        CPSi_SocConsumeRaw(size, socket);
    }
}
