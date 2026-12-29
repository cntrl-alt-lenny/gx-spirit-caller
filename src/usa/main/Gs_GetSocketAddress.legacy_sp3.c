#include "../game/gs_sockets.h"
#include "../game/datagrams.h"

int Gs_GetSocketAddress(int a, SocketAddress *b, int *c) {
    int r;
    b->length = (unsigned char)*c;
    r = SOC_GetSockName(a, b);
    *c = b->length;
    return Gs_CheckSocketResult(r, -1);
}
