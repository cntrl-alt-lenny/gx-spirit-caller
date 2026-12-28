#include "../game/datagrams.h"

/* Creates a connection that is started from here. Returns GT2_... */
int Gt2_CreateOutgoingConnection(Gt2Socket *socket, Gt2Connection **out, int address,
                                 unsigned short port) {
    int result = Gt2_CreateConnection(socket, out, address, port);

    if (result) {
        return result;
    }
    (*out)->state = GT2_STATE_SENT_CHALLENGE;
    (*out)->isOutgoing = 1;
    return GT2_SUCCESS;
}
