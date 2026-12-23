#pragma thumb on
#include "ov004_aoss.h"
/* recvfrom. */
extern int SOC_RecvFrom(int socket, void *buf, int size, int flags, AossSockaddr *from);
int func_ov004_021dbc2c(int socket, void *buf, int size, int flags, AossSockaddr *from, int *fromLength) {
    from->length = *fromLength;
    return SOC_RecvFrom(socket, buf, size, flags, from);
}
