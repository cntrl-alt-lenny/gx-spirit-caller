#pragma thumb on
#include "ov004_aoss.h"

struct SocketAddress;
extern int SOC_SendTo(int sock, const void *buf, int len, int flags, struct SocketAddress *to);

/* sendto. */
int Ov004_AossSendTo(int socket, const void *buf, int length, int flags, SocketAddress *to,
                     int toLength) {
    to->length = toLength;
    return SOC_SendTo(socket, buf, length, flags, to);
}
