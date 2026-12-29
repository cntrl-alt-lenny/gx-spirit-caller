#include "../game/datagrams.h"
#include "../game/gs_sockets.h"
#include "game/socket_address.h"

int Gs_BindSocket(int sock, SocketAddress *addr, unsigned char len) {
    SocketAddress tmp;

    if (addr->port == 0) {
        return 0;
    }
    tmp.raw = addr->raw;
    tmp.length = len;
    return Gs_CheckSocketResult(SOC_BindSocket(sock, &tmp), -1);
}
