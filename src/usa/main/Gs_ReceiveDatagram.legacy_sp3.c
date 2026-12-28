#include "../game/datagrams.h"

extern int SOC_RecvFrom(int sock, void *buf, int size, int flags, SocketAddress *from);
extern int Gs_CheckSocketResult(int result, int fallback);

/* `from` gets the sender's address, whose first byte is its length. */
int Gs_ReceiveDatagram(int sock, void *buffer, int size, int flags, SocketAddress *from,
                       int *fromLen) {
    from->length = (unsigned char)*fromLen;
    int result = SOC_RecvFrom(sock, buffer, size, flags, from);
    int length = from->length;
    *fromLen = length;
    return Gs_CheckSocketResult(result, -1);
}
