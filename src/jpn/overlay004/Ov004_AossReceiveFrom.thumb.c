#pragma thumb on
#include "ov004_aoss.h"

struct SocketAddress;
extern int SOC_RecvFrom(int sock, void *buf, int size, int flags, struct SocketAddress *from);

/* recvfrom. */
int Ov004_AossReceiveFrom(int socket, void *buf, int size, int flags, SocketAddress *from,
                          int *fromLength) {
    from->length = *fromLength;
    return SOC_RecvFrom(socket, buf, size, flags, from);
}
