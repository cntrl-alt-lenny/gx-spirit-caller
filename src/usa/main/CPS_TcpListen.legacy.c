#include "../game/cps.h"

extern void CPSi_SslListen(CpsSocket *conn);
extern void CPSi_TcpListenRaw(CpsSocket *self);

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
