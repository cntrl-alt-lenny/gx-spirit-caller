#include "../game/datagrams.h"

/* Creates the connection for a console that has sent a challenge. Returns GT2_... */
int Gt2_CreateIncomingConnection(Gt2Socket *socket, Gt2Connection **out, int address,
                                 unsigned short port) {
    int result = Gt2_CreateConnection(socket, out, address, port);

    if (result) {
        return result;
    }
    (*out)->state = GT2_STATE_WAIT_CHALLENGE;
    (*out)->isOutgoing = 0;
    return GT2_SUCCESS;
}
