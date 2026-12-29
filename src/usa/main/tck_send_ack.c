#include "../game/cps.h"

struct CpsSocket;

void tck_send_ack(struct CpsSocket *connection, int b) {
    tcp_send_handshake(connection, 0x10, b);
}
