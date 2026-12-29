#pragma thumb on
#include "../game/gs_sockets.h"
#include "ov004_aoss.h"

struct SocketAddress;

/* sendto. */
int Ov004_AossSendTo(int socket, const void *buf, int length, int flags, SocketAddress *to,
                     int toLength) {
    to->length = toLength;
    return SOC_SendTo(socket, buf, length, flags, to);
}
