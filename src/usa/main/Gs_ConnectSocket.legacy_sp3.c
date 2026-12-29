#include "../game/gs_sockets.h"
#include "../game/datagrams.h"

int Gs_ConnectSocket(int sock, SocketAddress *addr, unsigned char len) {
    SocketAddress tmp;

    tmp.raw = addr->raw;
    tmp.length = len;
    return Gs_CheckSocketResult(SOC_Connect(sock, &tmp), -1);
}
