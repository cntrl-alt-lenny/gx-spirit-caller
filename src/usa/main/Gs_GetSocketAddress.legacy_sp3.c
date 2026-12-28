#include "../game/datagrams.h"

extern int SOC_GetSockName(int self, SocketAddress *out);
extern int Gs_CheckSocketResult(int result, int fallback);

int Gs_GetSocketAddress(int a, SocketAddress *b, int *c) {
    int r;
    b->length = (unsigned char)*c;
    r = SOC_GetSockName(a, b);
    *c = b->length;
    return Gs_CheckSocketResult(r, -1);
}
