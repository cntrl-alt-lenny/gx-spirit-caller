#include "../game/cps.h"

/* Returns the unread data of the running thread's socket and stores its size in *length. */
u8 *CPS_SocRead(int *length) {
    CpsSocket *socket = gOsThreadInfo.current->socket;

    if (socket != NULL) {
        if (socket->state == CPS_STATE_DATAGRAM || socket->state == CPS_STATE_PING) {
            return udp_read_raw(length, socket);
        }
        if (socket->useSsl != 0) {
            return CPSi_SslRead(length, socket);
        }
        return CPSi_TcpReadRaw(length, socket);
    }
    *length = 0;
    return NULL;
}
