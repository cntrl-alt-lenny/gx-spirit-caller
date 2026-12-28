#include "../game/datagrams.h"

/* GT2_MESSAGE_PING, with the start of the packet. */
int Gt2_HandlePing(Gt2Connection *connection, unsigned char *packet, int size) {
    return Gt2_SendType0x67(connection, packet, size);
}
