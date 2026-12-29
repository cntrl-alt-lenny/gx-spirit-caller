#include "../game/secure_session.h"
#include "../game/cps.h"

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
