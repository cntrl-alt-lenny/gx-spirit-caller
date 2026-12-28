#pragma thumb on
#include "ov004_aoss.h"

struct SocketAddress;
extern int SOC_BindSocket(int socket, struct SocketAddress *src);

/* bind. The library takes the length from the address itself. */
int Ov004_AossBind(int socket, SocketAddress *address, int length) {
    address->length = length;
    return SOC_BindSocket(socket, address);
}
