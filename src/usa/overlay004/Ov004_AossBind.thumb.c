#pragma thumb on
#include "../game/gs_sockets.h"
#include "ov004_aoss.h"

struct SocketAddress;

/* bind. The library takes the length from the address itself. */
int Ov004_AossBind(int socket, SocketAddress *address, int length) {
    address->length = length;
    return SOC_BindSocket(socket, address);
}
