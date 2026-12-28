#include "../game/datagrams.h"

/* Answers a ping: sends the same packet back as GT2_MESSAGE_PONG. */
int Gt2_SendType0x67(Gt2Connection *connection, unsigned char *packet, int size) {
    packet[2] = GT2_MESSAGE_PONG;
    return Gt2_SendToPeer(connection, packet, size);
}
