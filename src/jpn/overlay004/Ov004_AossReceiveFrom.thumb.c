#pragma thumb on
#include "ov004_aoss.h"

extern int SOC_RecvFrom(int socket, void *buf, int size, int flags, AossSockaddr *from);

/* recvfrom. */
int Ov004_AossReceiveFrom(int socket, void *buf, int size, int flags, AossSockaddr *from,
                          int *fromLength) {
    from->length = *fromLength;
    return SOC_RecvFrom(socket, buf, size, flags, from);
}
