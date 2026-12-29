#include "../game/network_packets.h"
#include "../game/secure_session.h"
#include "../game/cps.h"

void CPS_TcpListen(void) {
    CpsSocket *obj = gOsThreadInfo.current->socket;

    if (obj == 0) {
        return;
    }
    if (obj->useSsl != 0) {
        CPSi_SslListen(obj);
    } else {
        CPSi_TcpListenRaw(obj);
    }
}
