#include "../game/peer_socket.h"

struct Gt2Connection;

void Gt2_RejectAttempt(void *p,char *message, int length) {
    Gt2_RejectConnection(p, message, length);
}
