#include "../game/peer_socket.h"
#include "../game/datagrams.h"

extern int Gt2_SendAcceptance(Gt2Connection *o);

int Gt2_AcceptConnection(Gt2Connection *o, Gt2Callbacks *src) {
    if (o->isDecisionPending != 0) {
        o->isDecisionPending = 0;
        return 0;
    }
    o->isDecisionPending = 0;
    if (o->state != 4) {
        return 0;
    }
    Gt2_SendAcceptance(o);
    o->state = 5;
    if (src != 0) {
        o->callbacks = *src;
    }
    return 1;
}
